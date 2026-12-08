def validName(name):
  name=name.strip()     
  if  name.isdigit():
    print("Invalid name. Please enter only alphabetical characters.")
    #name = input("Enter a name or a part of it to search: ")
    return False
  else:
    return name
#loads contacts from a file and returns a list of contacts.

def validPhone(phone_no):
  phone_no=phone_no.strip()

  if len(phone_no)!=10 or not phone_no.isdigit():
    print("Invalid phone number format. Phone number should be a 10-digit number.")
    return False
  else:
    return True

def validEmail(email):
  email=email.strip()
  #print(email,email.isdigit())
  if '@' not in email or '.' not in email:
    print("Invalid email. Please enter a valid email address.")
    return False
  else:
    return True

def load_contacts_from_file(filename):
    try:
        with open(filename, "r") as file:
            lines = file.readlines()
            contacts = {}
            for line in lines:
                if not line.strip():
                    continue
                # Each line is saved as ",Name,Phone,Email" (see save_contacts_to_file)
                contact_data = line.strip().split(',')
                #print(contact_data)
                #print( validName(contact_data[1]) , validPhone(contact_data[3]) , validEmail(contact_data[2]))
                if len(contact_data) == 4 and validName(contact_data[1]) and validPhone(contact_data[2]) and validEmail(contact_data[3]):
                    contacts[contact_data[2]] = {
                    "Name": contact_data[1],
                    "Email": contact_data[3]
                    }
            return contacts
    except IOError:
        print("Error loading contacts from file.")
        return {}

filename = "ContactInformation.txt"
contacts = load_contacts_from_file(filename)

#Adds a new contact to the contacts list.

def add_contact(contacts):
    name = input("Enter the contact's name: ")

    while  name.isdigit():
        print("Invalid name. Please enter only alphabetical characters.")
        name=input("Enter the contact's name:")

    phone_no =input("Enter the contact's phone number: ")

    while len(phone_no)!=10 or not phone_no.isdigit():
        print("Invalid phone number format. Phone number should be a 10-digit number.")
        phone_no =input("Enter the contact's phone number: ")

    email = input("Enter the contact's email: ")

    while '@' not in email or '.' not in email:
        print("Invalid email. Please enter a valid email address.")
        email = input("Enter the contact's email: ")


    if phone_no in contacts:
            print("This phone number is already saved in your contacts.")
            return
    contacts[phone_no] = {
        "Name": name,
        "Email": email
    }

    print("Contact added successfully.")

#Displays all contacts in the contacts list.

def view_contacts(contacts):
    print("---- Contact List ----")
    for contact in contacts:
        print_contact_details(contact)
    print("----------------------")

#Searches contacts by name and displays matching contacts.

def search_contacts_by_name(contacts):
    search_name = input("Enter a name or a part of it to search: ")
    while not validName(search_name):
        search_name = input("Enter a name or a part of it to search: ")
    matching_contacts = ''
    for contact in contacts:
        if search_name.lower() in contacts[contact]["Name"].lower():
          matching_contacts = contact 
          break

    if not matching_contacts:
        print("No matching contacts found.")
    else:
        print("Matching contacts:")
        print_contact_details(matching_contacts)

#Prints the details of a contact.

def print_contact_details(phone):
    print()
    print("Name:", contacts[phone]["Name"])
    print("Phone number:", phone )
    print("Email:",contacts[phone]["Email"])
    print("------------------------")

#Searches contacts by phone number and displays matching contacts.

def search_contacts_by_phone(contacts):
    phone_number =input("Enter a phone number to search: ")

    while not phone_number.isdigit():
        print("Invalid phone number. Please enter only digits.")
        phone_number =input("Enter a phone number to search: ")

    if  phone_number in contacts:
      print_contact_details( phone_number)
      return phone_number
    else:
        print("No matching contacts found.")
        return 'Not found'

#Updates an existing contact in the contacts list.

def update_contact(contacts):
  phone_number = search_contacts_by_phone(contacts)
  if phone_number == 'Not found':
    return
  else:
    name = input("Enter the contact's name: "+contacts[phone_number]['Name'])  
    while not name.isalpha():  
      print("Invalid name. Please enter only alphabetical characters.")
      name=input("Enter the contact's name:")
    contacts[phone_number]['Name'] = name

    email = input("Enter the contact's email: "+contacts[phone_number]['Email'])
    while '@' not in email or '.' not in email:
        print("Invalid email. Please enter a valid email address.")
        email = input("Enter the contact's email: ")
    contacts[phone_number]['Email'] = email
    print("Contact updated successfully.")
  return              


#Deletes a contact from the contacts list.

def delete_contact(contacts):
    search_phone =input("Enter the phone number of the contact to delete: ")

    while not search_phone.isdigit():
        print("Invalid phone number. Please enter only digits.")
        search_phone =input("Enter a phone number of the contact to delete:")

    if search_phone in contacts:
       print ( contacts.pop(search_phone)," contact is deleted successfully.")
    else:
        print("No matching contacts found. Deletion failed.")

#Saves contacts to a file.

def save_contacts_to_file(contacts, filename):
    try:
        ofile =  open(filename, "w") 
        for phone in contacts:
           ofile.write(f",{contacts[phone]['Name']},{phone},{contacts[phone]['Email']}\n")
        print("Contacts saved successfully.")
    except IOError:
        print("Error saving contacts to file.")

#Main loop.

while True:
    print("Contact Management System")
    print("1. Add Contact")
    print("2. View Contacts")
    print("3. Search Contacts by Name")
    print("4. Search Contacts by Phone")
    print("5. Update Contact")
    print("6. Delete Contact")
    print("7. Save Contacts to File")
    print("8. Exit")

    choice = input("Enter your choice: ")

    if choice == "1":
        add_contact(contacts)
    elif choice == "2":
        view_contacts(contacts)
    elif choice == "3":
        search_contacts_by_name(contacts)
    elif choice == "4":
        search_contacts_by_phone(contacts)
    elif choice == "5":
        update_contact(contacts)
    elif choice == "6":
        delete_contact(contacts)
    elif choice == "7":
        save_contacts_to_file(contacts, filename)
    elif choice == "8":
        save_contacts_to_file(contacts, 'out')
        print("Exiting...")
        break
    else:
        print("Invalid choice. Please try again.")
